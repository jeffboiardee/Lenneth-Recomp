#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::DrawNode::onDraw(Mat4 const&, unsigned int) (ELF 0x6edb48). The generated body is excluded in
// CMakeLists.txt. The flags argument is unused by the original body. Callees are reached by vaddr through lift_fcall, so
// an unported callee aborts with "no host function registered".

extern "C" {
void glBindBuffer(unsigned int target, unsigned int buffer);
void glBufferData(unsigned int target, long size, const void *data, unsigned int usage);
void glDrawArrays(unsigned int mode, int first, int count);
void glVertexAttribPointer(unsigned int index, int size, unsigned int type, unsigned char normalized, int stride,
                           const void *pointer);
}

namespace {

constexpr unsigned int kGlArrayBuffer = 0x8892;
constexpr unsigned int kGlStreamDraw = 0x88e0;
constexpr unsigned int kGlTriangles = 0x0004;
constexpr unsigned int kGlFloat = 0x1406;
constexpr unsigned int kGlUnsignedByte = 0x1401;
constexpr unsigned long kVertexStride = 20;

// Renderer draw statistics live at Renderer + 0x1b00a0: [0] counts draw calls, [1] accumulates vertex counts.
constexpr unsigned long kRendererStatsOffset = 0x1b00a0;

template <typename T>
T &field(void *obj, unsigned long offset) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(obj) + offset);
}

}  // namespace

void cocos2d_DrawNode_onDraw(void *self, const void *transform, unsigned int) {
    void *glState = reinterpret_cast<void *>(lift_fcall(0x6ff61cUL, self));
    lift_fcall(0x773a44UL, glState, transform);
    lift_fcall(0x78c258UL, field<unsigned int>(self, 0x320), field<unsigned int>(self, 0x324));

    if (field<unsigned char>(self, 0x420) != 0) {
        glBindBuffer(kGlArrayBuffer, field<unsigned int>(self, 0x2c4));
        const long capacity = field<int>(self, 0x2d8);
        glBufferData(kGlArrayBuffer, capacity * 20, field<const void *>(self, 0x2e0), kGlStreamDraw);
        field<unsigned char>(self, 0x420) = 0;
    }

    const long config = lift_fcall(0x738ea0UL);
    const bool shareableVao = (lift_fcall(0x739038UL, config) & 1) != 0;
    if (shareableVao) {
        lift_fcall(0x78c740UL, field<unsigned int>(self, 0x2c0));
    } else {
        lift_fcall(0x78c798UL, 7u);
        glBindBuffer(kGlArrayBuffer, field<unsigned int>(self, 0x2c4));
        glVertexAttribPointer(0, 2, kGlFloat, 0, kVertexStride, nullptr);
        glVertexAttribPointer(1, 4, kGlUnsignedByte, 1, kVertexStride, reinterpret_cast<const void *>(8));
        glVertexAttribPointer(2, 2, kGlFloat, 0, kVertexStride, reinterpret_cast<const void *>(12));
    }

    const int vertexCount = field<int>(self, 0x2dc);
    glDrawArrays(kGlTriangles, 0, vertexCount);
    glBindBuffer(kGlArrayBuffer, 0);
    if (shareableVao) {
        lift_fcall(0x78c740UL, 0u);
    }

    const long director = lift_fcall(0x73b614UL);
    unsigned char *renderer = *reinterpret_cast<unsigned char **>(reinterpret_cast<unsigned char *>(director) + 0x198);
    auto *stats = reinterpret_cast<long *>(renderer + kRendererStatsOffset);
    stats[0] += 1;
    stats[1] += vertexCount;
}

static lift_fn_register lift_reg_cocos2d_DrawNode_onDraw(
    0x6edb48UL, reinterpret_cast<void *>(&cocos2d_DrawNode_onDraw));
