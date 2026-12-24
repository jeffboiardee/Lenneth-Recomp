#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of the cocos2d::Renderer visit path: processRenderCommand (ELF 0x77dbb4), visitRenderQueue (0x77e25c),
// drawBatchedTriangles (0x77de00), fillVerticesAndIndices (0x77e8c8), RenderQueue::restoreRenderState (0x77cdd8) and
// TrianglesCommand::useMaterial (0x78c184). The generated bodies for the last three are excluded in CMakeLists.txt
// because they call variadic GL prototypes, which pass arguments incorrectly on Apple arm64. The typed GL externs
// below are used instead.

extern "C" {
unsigned char glIsEnabled(unsigned int cap);
void glGetBooleanv(unsigned int pname, unsigned char *params);
void glDepthMask(unsigned char flag);
void glEnable(unsigned int cap);
void glDisable(unsigned int cap);
void glBindBuffer(unsigned int target, unsigned int buffer);
void glBufferData(unsigned int target, long size, const void *data, unsigned int usage);
void glDrawElements(unsigned int mode, int count, unsigned int type, const void *indices);
void glVertexAttribPointer(unsigned int index, int size, unsigned int type, unsigned char normalized, int stride,
                           const void *pointer);
#if !defined(__linux__)
void *glMapBufferOES(unsigned int target, unsigned int access);
unsigned char glUnmapBufferOES(unsigned int target);
#else
void (*eglGetProcAddress(const char *name))(void);
#endif
}

#if defined(__linux__)
// Mesa's libGLESv2 exports only core entry points: the OES buffer mapping comes from eglGetProcAddress. (Copied
// through memcpy: the translated build would route a function-pointer cast through its call adapters.)
namespace {
template <class F>
F gl_proc(const char *name) {
    F fn = nullptr;
    void (*p)(void) = eglGetProcAddress(name);
    std::memcpy(&fn, &p, sizeof fn);
    return fn;
}
void *glMapBufferOES(unsigned int target, unsigned int access) {
    static const auto fn = gl_proc<void *(*)(unsigned int, unsigned int)>("glMapBufferOES");
    return fn != nullptr ? fn(target, access) : nullptr;
}
unsigned char glUnmapBufferOES(unsigned int target) {
    static const auto fn = gl_proc<unsigned char (*)(unsigned int)>("glUnmapBufferOES");
    return fn != nullptr ? fn(target) : 0;
}
}  // namespace
#endif

namespace {

constexpr unsigned long kGroupsBegin = 0x40;
constexpr unsigned long kVertexBuffer = 0x78;
constexpr unsigned long kLastBatchedMesh = 0x58;
constexpr unsigned long kTrianglesBegin = 0x60;
constexpr unsigned long kTrianglesEnd = 0x68;
constexpr unsigned long kBatchCapacity = 0x1b0084;
constexpr unsigned long kBatchArray = 0x1b0088;
constexpr unsigned long kVao = 0x1b0078;
constexpr unsigned long kVbo = 0x1b007c;
constexpr unsigned long kIbo = 0x1b0080;
constexpr unsigned long kPendingVertices = 0x1b0090;
constexpr unsigned long kPendingIndices = 0x1b0094;
constexpr unsigned long kDrawCalls = 0x1b00a0;
constexpr unsigned long kDrawIndices = 0x1b00a8;
constexpr unsigned long kDepthEnabled = 0x1b00b1;
constexpr unsigned long kIndexBuffer = 0x180078;

constexpr unsigned int kGlDepthTest = 0xb71;
constexpr unsigned int kGlCullFace = 0xb44;
constexpr unsigned int kGlBlend = 0xbe2;
constexpr unsigned int kGlDepthWriteMask = 0xb72;
constexpr unsigned int kGlArrayBuffer = 0x8892;
constexpr unsigned int kGlElementArrayBuffer = 0x8893;
constexpr unsigned int kGlStaticDraw = 0x88e4;
constexpr unsigned int kGlDynamicDraw = 0x88e8;
constexpr unsigned int kGlWriteOnly = 0x88b9;
constexpr unsigned int kGlFloat = 0x1406;
constexpr unsigned int kGlUnsignedByte = 0x1401;
constexpr unsigned int kGlUnsignedShort = 0x1403;
constexpr unsigned int kGlTriangles = 4;

// Batch entry layout: {TrianglesCommand *cmd; short count; short offset;}, stride 0x10.
struct BatchEntry {
    void *cmd;
    short count;
    short offset;
};

template <typename T>
T &at(void *base, unsigned long off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

const void *offset_ptr(unsigned long off) {
    return reinterpret_cast<const void *>(static_cast<uintptr_t>(off));
}

StateBlock *default_state_block() {
    return *reinterpret_cast<StateBlock **>(static_cast<uintptr_t>(lift_load(&PTR__defaultState_00bc15e8, 0, 8)));
}

void set_gl_cap(unsigned int cap, bool on) {
    if (on) {
        glEnable(cap);
    } else {
        glDisable(cap);
    }
}

void flush_last_mesh(Renderer *self) {
    void *&last = at<void *>(self, kLastBatchedMesh);
    if (last != nullptr) {
        cocos2d_MeshCommand_postBatchDraw(static_cast<MeshCommand *>(last));
        last = nullptr;
    }
}

void flush_batches(Renderer *self) {
    cocos2d_Renderer_drawBatchedTriangles(self);
    flush_last_mesh(self);
}

void setup_depth_pass(Renderer *self) {
    bool depth = at<unsigned char>(self, kDepthEnabled) != 0;
    set_gl_cap(kGlDepthTest, depth);
    glDepthMask(depth);
    glEnable(kGlBlend);
    StateBlock *state = default_state_block();
    cocos2d_RenderState_StateBlock_setDepthTest(state, depth);
    cocos2d_RenderState_StateBlock_setDepthWrite(state, depth);
    cocos2d_RenderState_StateBlock_setBlend(state, true);
    glDisable(kGlCullFace);
    cocos2d_RenderState_StateBlock_setCullFace(state, false);
}

void setup_opaque_pass(Renderer *self) {
    (void)self;
    glEnable(kGlDepthTest);
    glDepthMask(1);
    glDisable(kGlBlend);
    glEnable(kGlCullFace);
    StateBlock *state = default_state_block();
    cocos2d_RenderState_StateBlock_setDepthTest(state, true);
    cocos2d_RenderState_StateBlock_setDepthWrite(state, true);
    cocos2d_RenderState_StateBlock_setBlend(state, false);
    cocos2d_RenderState_StateBlock_setCullFace(state, true);
}

void setup_transparent_pass(Renderer *self) {
    (void)self;
    glEnable(kGlDepthTest);
    glDepthMask(0);
    glEnable(kGlBlend);
    glEnable(kGlCullFace);
    StateBlock *state = default_state_block();
    cocos2d_RenderState_StateBlock_setDepthTest(state, true);
    cocos2d_RenderState_StateBlock_setDepthWrite(state, false);
    cocos2d_RenderState_StateBlock_setBlend(state, true);
    cocos2d_RenderState_StateBlock_setCullFace(state, true);
}

// One visit bucket of a RenderQueue: vector at `base` (begin/end), with the GL state set by `setup`.
void visit_bucket(Renderer *self, RenderQueue *queue, unsigned long base, void (*setup)(Renderer *)) {
    void **begin = at<void **>(queue, base);
    void **end = at<void **>(queue, base + 8);
    if (begin == end) {
        return;
    }
    setup(self);
    for (void **it = begin; it != end; ++it) {
        cocos2d_Renderer_processRenderCommand(self, static_cast<RenderCommand *>(*it));
    }
    flush_batches(self);
}

}  // namespace

void cocos2d_RenderQueue_restoreRenderState(RenderQueue *self) {
    unsigned char *q = reinterpret_cast<unsigned char *>(self);
    set_gl_cap(kGlCullFace, q[0x78] != 0);
    cocos2d_RenderState_StateBlock_setCullFace(default_state_block(), q[0x78] != 0);
    set_gl_cap(kGlDepthTest, q[0x79] != 0);
    cocos2d_RenderState_StateBlock_setDepthTest(default_state_block(), q[0x79] != 0);
    glDepthMask(q[0x7a]);
    cocos2d_RenderState_StateBlock_setDepthWrite(default_state_block(), q[0x79] != 0);
}

void cocos2d_TrianglesCommand_useMaterial(TrianglesCommand *self) {
    unsigned char *c = reinterpret_cast<unsigned char *>(self);
    cocos2d_GL_bindTexture2D(at<unsigned int>(c, 0x1c));
    unsigned int texture1 = at<unsigned int>(c, 0x90);
    if (texture1 != 0) {
        cocos2d_GL_bindTexture2DN(1, texture1);
    }
    cocos2d_GL_blendFunc(at<unsigned int>(c, 0x30), at<unsigned int>(c, 0x34));
    cocos2d_GLProgramState_apply(at<GLProgramState *>(c, 0x20), reinterpret_cast<Mat4 *>(c + 0x50));
}

void cocos2d_Renderer_fillVerticesAndIndices(Renderer *self, TrianglesCommand *cmd) {
    unsigned char *base = reinterpret_cast<unsigned char *>(self);
    unsigned char *c = reinterpret_cast<unsigned char *>(cmd);
    int vertex_base = at<int>(base, kPendingVertices);
    int index_base = at<int>(base, kPendingIndices);
    int vertex_count = *reinterpret_cast<int *>(c + 0x48);
    int index_count = *reinterpret_cast<int *>(c + 0x4c);

    unsigned char *vertices = *reinterpret_cast<unsigned char **>(c + 0x38);
    std::memcpy(base + kVertexBuffer + static_cast<long>(vertex_base) * 0x18, vertices,
                static_cast<size_t>(vertex_count) * 0x18);

    Mat4 *transform = reinterpret_cast<Mat4 *>(c + 0x50);
    for (int i = 0; i < vertex_count; ++i) {
        float *v = reinterpret_cast<float *>(base + kVertexBuffer + static_cast<long>(vertex_base + i) * 0x18);
        cocos2d_Mat4_transformVector(transform, v[0], v[1], v[2], 1.0f, reinterpret_cast<Vec3 *>(v));
    }

    short *indices = *reinterpret_cast<short **>(c + 0x40);
    short *index_buffer = reinterpret_cast<short *>(base + kIndexBuffer);
    for (int i = 0; i < index_count; ++i) {
        index_buffer[index_base + i] = static_cast<short>(indices[i] + static_cast<short>(vertex_base));
    }

    at<int>(base, kPendingVertices) = vertex_base + vertex_count;
    at<int>(base, kPendingIndices) = index_base + index_count;
}

void cocos2d_Renderer_drawBatchedTriangles(Renderer *self) {
    void **cmds_begin = at<void **>(self, kTrianglesBegin);
    void **cmds_end = at<void **>(self, kTrianglesEnd);
    if (cmds_begin == cmds_end) {
        return;
    }

    at<int>(self, kPendingVertices) = 0;
    at<int>(self, kPendingIndices) = 0;
    BatchEntry *batches = at<BatchEntry *>(self, kBatchArray);
    batches[0] = BatchEntry{nullptr, 0, 0};

    int current = 0;
    bool first = true;
    int previous_material = -1;
    for (void **it = cmds_begin; it != cmds_end; ++it) {
        unsigned char *cmd = static_cast<unsigned char *>(*it);
        int material = *reinterpret_cast<int *>(cmd + 0x18);
        bool force_depth_write = cmd[0x11] != 0;
        cocos2d_Renderer_fillVerticesAndIndices(self, reinterpret_cast<TrianglesCommand *>(cmd));

        bool start_new_batch = (!first && previous_material != material) || force_depth_write;
        if (start_new_batch) {
            int next = first ? current : current + 1;
            if (!first) {
                batches[next].offset = static_cast<short>(batches[current].count + batches[current].offset);
            }
            batches[next].cmd = cmd;
            batches[next].count = static_cast<short>(*reinterpret_cast<int *>(cmd + 0x4c));
            current = next;
        } else {
            if (!first && *reinterpret_cast<int *>(static_cast<unsigned char *>(batches[current].cmd) + 0x18) !=
                              material) {
                std::fprintf(stderr, "cocos2d-x assert: drawBatchedTriangles material mismatch in batch\n");
            }
            batches[current].count = static_cast<short>(batches[current].count + *reinterpret_cast<int *>(cmd + 0x4c));
            batches[current].cmd = cmd;
        }
        previous_material = force_depth_write ? -1 : material;
        first = false;

        int &capacity = at<int>(self, kBatchCapacity);
        if (capacity <= current + 1) {
            capacity = static_cast<int>(static_cast<double>(capacity) * 1.4);
            batches = static_cast<BatchEntry *>(
                std::realloc(batches, static_cast<size_t>(capacity) * sizeof(BatchEntry)));
            at<BatchEntry *>(self, kBatchArray) = batches;
        }
    }

    unsigned char *config = reinterpret_cast<unsigned char *>(static_cast<uintptr_t>(cocos2d_Configuration_getInstance()));
    bool shareable_vao = (cocos2d_Configuration_supportsShareableVAO() & 1) != 0;
    bool map_buffer = (config[0x1c] & 1) != 0;
    int pending_vertices = at<int>(self, kPendingVertices);
    int pending_indices = at<int>(self, kPendingIndices);

    unsigned char *base = reinterpret_cast<unsigned char *>(self);
    // The vertex and index buffers are inline arrays in the Renderer, not pointers.
    void *vertex_buffer = base + kVertexBuffer;
    void *index_buffer = base + kIndexBuffer;

    if (!(shareable_vao && map_buffer)) {
        glBindBuffer(kGlArrayBuffer, at<unsigned int>(self, kVbo));
        glBufferData(kGlArrayBuffer, static_cast<long>(pending_vertices) * 0x18, vertex_buffer, kGlDynamicDraw);
        cocos2d_GL_enableVertexAttribs(7);
        glVertexAttribPointer(0, 3, kGlFloat, 0, 0x18, offset_ptr(0));
        glVertexAttribPointer(1, 4, kGlUnsignedByte, 1, 0x18, offset_ptr(0xc));
        glVertexAttribPointer(2, 2, kGlFloat, 0, 0x18, offset_ptr(0x10));
    } else {
        cocos2d_GL_bindVAO(at<unsigned int>(self, kVao));
        glBindBuffer(kGlArrayBuffer, at<unsigned int>(self, kVbo));
        glBufferData(kGlArrayBuffer, static_cast<long>(pending_vertices) * 0x18, nullptr, kGlStaticDraw);
        void *mapped = glMapBufferOES(kGlArrayBuffer, kGlWriteOnly);
        std::memcpy(mapped, vertex_buffer, static_cast<size_t>(pending_vertices) * 0x18);
        glUnmapBufferOES(kGlArrayBuffer);
        glBindBuffer(kGlArrayBuffer, 0);
    }

    glBindBuffer(kGlElementArrayBuffer, at<unsigned int>(self, kIbo));
    glBufferData(kGlElementArrayBuffer, static_cast<long>(pending_indices) * 2, index_buffer, kGlStaticDraw);

    for (int i = 0; i <= current; ++i) {
        BatchEntry &entry = batches[i];
        cocos2d_TrianglesCommand_useMaterial(static_cast<TrianglesCommand *>(entry.cmd));
        glDrawElements(kGlTriangles, entry.count, kGlUnsignedShort,
                       offset_ptr(static_cast<unsigned long>(static_cast<unsigned short>(entry.offset)) << 1));
        at<long>(self, kDrawCalls) += 1;
        at<unsigned long>(self, kDrawIndices) += static_cast<unsigned short>(entry.count);
    }

    if (!shareable_vao) {
        glBindBuffer(kGlArrayBuffer, 0);
        glBindBuffer(kGlElementArrayBuffer, 0);
    } else {
        cocos2d_GL_bindVAO(0);
    }

    at<void **>(self, kTrianglesEnd) = at<void **>(self, kTrianglesBegin);
    at<int>(self, kPendingVertices) = 0;
    at<int>(self, kPendingIndices) = 0;
}

void cocos2d_Renderer_processRenderCommand(Renderer *self, RenderCommand *cmd) {
    unsigned char *c = reinterpret_cast<unsigned char *>(cmd);
    switch (*reinterpret_cast<int *>(c + 8)) {
    case 2:
        flush_batches(self);
        cocos2d_CustomCommand_execute(reinterpret_cast<CustomCommand *>(cmd));
        break;
    case 3:
        flush_batches(self);
        cocos2d_BatchCommand_execute(reinterpret_cast<BatchCommand *>(cmd));
        break;
    case 4: {
        flush_batches(self);
        unsigned char *group = at<unsigned char *>(self, kGroupsBegin) +
                               static_cast<long>(*reinterpret_cast<int *>(c + 0x18)) * 0x80;
        cocos2d_Renderer_visitRenderQueue(self, reinterpret_cast<RenderQueue *>(group));
        break;
    }
    case 5: {
        MeshCommand *mesh = reinterpret_cast<MeshCommand *>(cmd);
        cocos2d_Renderer_drawBatchedTriangles(self);
        void *&last = at<void *>(self, kLastBatchedMesh);
        if (c[0x11] == 0 && last != nullptr &&
            cocos2d_MeshCommand_getMaterialID(static_cast<MeshCommand *>(last)) ==
                cocos2d_MeshCommand_getMaterialID(mesh)) {
            cocos2d_MeshCommand_batchDraw(mesh);
            break;
        }
        flush_last_mesh(self);
        if (c[0x11] == 0) {
            cocos2d_MeshCommand_preBatchDraw(mesh);
            cocos2d_MeshCommand_batchDraw(mesh);
            at<void *>(self, kLastBatchedMesh) = cmd;
        } else {
            cocos2d_MeshCommand_execute(mesh);
        }
        break;
    }
    case 6:
        flush_batches(self);
        cocos2d_PrimitiveCommand_execute(reinterpret_cast<PrimitiveCommand *>(cmd));
        break;
    case 7:
        flush_last_mesh(self);
        if (static_cast<long>(*reinterpret_cast<int *>(c + 0x48)) + static_cast<long>(at<int>(self, kPendingVertices)) >
                0x10000 ||
            static_cast<long>(*reinterpret_cast<int *>(c + 0x4c)) +
                    static_cast<long>(at<int>(self, kPendingIndices)) >
                0x18000) {
            cocos2d_Renderer_drawBatchedTriangles(self);
        }
        {
            void **&end = at<void **>(self, kTrianglesEnd);
            void *value = cmd;
            if (end == at<void **>(self, kTrianglesEnd + 0x8)) {
                lift_vector_push_back<void *>(&at<void *>(self, kTrianglesBegin), &value);
            } else {
                *end = value;
                end += 1;
            }
        }
        at<int>(self, kPendingIndices) += *reinterpret_cast<int *>(c + 0x4c);
        at<int>(self, kPendingVertices) += *reinterpret_cast<int *>(c + 0x48);
        break;
    default:
        break;
    }
}

void cocos2d_Renderer_visitRenderQueue(Renderer *self, RenderQueue *queue) {
    unsigned char *q = reinterpret_cast<unsigned char *>(queue);
    q[0x79] = glIsEnabled(kGlDepthTest) != 0;
    q[0x78] = glIsEnabled(kGlCullFace) != 0;
    glGetBooleanv(kGlDepthWriteMask, &q[0x7a]);

    visit_bucket(self, queue, 0x00, setup_depth_pass);
    visit_bucket(self, queue, 0x18, setup_opaque_pass);
    visit_bucket(self, queue, 0x30, setup_transparent_pass);
    visit_bucket(self, queue, 0x48, setup_depth_pass);
    visit_bucket(self, queue, 0x60, setup_depth_pass);

    cocos2d_RenderQueue_restoreRenderState(queue);
}

static lift_fn_register lift_reg_renderer_process_render_command(0x77dbb4UL, reinterpret_cast<void *>(&cocos2d_Renderer_processRenderCommand));
static lift_fn_register lift_reg_renderer_visit_render_queue(0x77e25cUL, reinterpret_cast<void *>(&cocos2d_Renderer_visitRenderQueue));
static lift_fn_register lift_reg_renderer_draw_batched_triangles(0x77de00UL, reinterpret_cast<void *>(&cocos2d_Renderer_drawBatchedTriangles));
static lift_fn_register lift_reg_renderer_fill_vertices_and_indices(0x77e8c8UL, reinterpret_cast<void *>(&cocos2d_Renderer_fillVerticesAndIndices));
static lift_fn_register lift_reg_render_queue_restore_render_state(0x77cdd8UL, reinterpret_cast<void *>(&cocos2d_RenderQueue_restoreRenderState));
static lift_fn_register lift_reg_trianglescommand_use_material(0x78c184UL, reinterpret_cast<void *>(&cocos2d_TrianglesCommand_useMaterial));
