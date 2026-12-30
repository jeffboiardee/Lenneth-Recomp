#include "native_port/src/ff_icon.h"

#include <cstdio>

// The build has no GLES headers (as in src/game_main.cpp): the parts of GLES 2.0 / EGL used here.
using GLenum = unsigned int;
using GLuint = unsigned int;
using GLint = int;
using GLsizei = int;
using GLboolean = unsigned char;
using GLfloat = float;
extern "C" {
using EglProc = void (*)();
EglProc eglGetProcAddress(const char *name);
GLuint glCreateProgram(void);
GLuint glCreateShader(GLenum type);
void glShaderSource(GLuint shader, GLsizei count, const char *const *string, const GLint *length);
void glCompileShader(GLuint shader);
void glGetShaderiv(GLuint shader, GLenum name, GLint *out);
void glAttachShader(GLuint program, GLuint shader);
void glBindAttribLocation(GLuint program, GLuint index, const char *name);
void glLinkProgram(GLuint program);
GLint glGetUniformLocation(GLuint program, const char *name);
void glUseProgram(GLuint program);
void glUniform1f(GLint location, GLfloat v);
void glGetIntegerv(GLenum name, GLint *out);
void glGetVertexAttribiv(GLuint index, GLenum name, GLint *out);
void glGetVertexAttribPointerv(GLuint index, GLenum name, void **out);
GLboolean glIsEnabled(GLenum cap);
void glEnable(GLenum cap);
void glDisable(GLenum cap);
void glBlendFunc(GLenum src, GLenum dst);
void glBlendFuncSeparate(GLenum src_rgb, GLenum dst_rgb, GLenum src_alpha, GLenum dst_alpha);
void glViewport(GLint x, GLint y, GLsizei width, GLsizei height);
void glBindBuffer(GLenum target, GLuint buffer);
void glEnableVertexAttribArray(GLuint index);
void glDisableVertexAttribArray(GLuint index);
void glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *p);
void glDrawArrays(GLenum mode, GLint first, GLsizei count);
}

namespace {

constexpr GLenum GL_TRIANGLE_STRIP = 0x0005, GL_ONE = 1, GL_ONE_MINUS_SRC_ALPHA = 0x0303, GL_FLOAT = 0x1406,
                 GL_FALSE = 0, GL_CULL_FACE = 0x0B44, GL_DEPTH_TEST = 0x0B71, GL_STENCIL_TEST = 0x0B90,
                 GL_VIEWPORT = 0x0BA2, GL_BLEND = 0x0BE2, GL_SCISSOR_TEST = 0x0C11, GL_BLEND_DST_RGB = 0x80C8,
                 GL_BLEND_SRC_RGB = 0x80C9, GL_BLEND_DST_ALPHA = 0x80CA, GL_BLEND_SRC_ALPHA = 0x80CB,
                 GL_VERTEX_ATTRIB_ARRAY_ENABLED = 0x8622, GL_VERTEX_ATTRIB_ARRAY_SIZE = 0x8623,
                 GL_VERTEX_ATTRIB_ARRAY_STRIDE = 0x8624, GL_VERTEX_ATTRIB_ARRAY_TYPE = 0x8625,
                 GL_VERTEX_ATTRIB_ARRAY_POINTER = 0x8645, GL_VERTEX_ATTRIB_ARRAY_NORMALIZED = 0x886A,
                 GL_ARRAY_BUFFER = 0x8892, GL_ARRAY_BUFFER_BINDING = 0x8894,
                 GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING = 0x889F, GL_FRAGMENT_SHADER = 0x8B30,
                 GL_VERTEX_SHADER = 0x8B31, GL_COMPILE_STATUS = 0x8B81, GL_CURRENT_PROGRAM = 0x8B8D;

const char *const kVertex = "attribute vec2 a_pos;\n"
                            "varying vec2 v_pos;\n"
                            "void main() { v_pos = a_pos; gl_Position = vec4(a_pos, 0.0, 1.0); }\n";
// In a square of -1..1: the distance to the nearer triangle gives a white sign with a soft dark rim.
const char *const kFragment =
    "precision mediump float;\n"
    "varying vec2 v_pos;\n"
    "uniform float u_pixel;\n"
    "float triangle(vec2 p, float left) {\n"
    "    float x = p.x - left;\n"
    "    float slant = (abs(p.y) - 0.5 * (1.0 - x / 0.66)) * 0.797;\n"
    "    return max(-x, slant);\n"
    "}\n"
    "void main() {\n"
    "    float d = min(triangle(v_pos, -0.66), triangle(v_pos, 0.02));\n"
    "    float fill = 1.0 - smoothstep(-u_pixel, u_pixel, d);\n"
    "    float rim = 1.0 - smoothstep(0.05, 0.05 + 2.0 * u_pixel, d);\n"
    "    gl_FragColor = vec4(vec3(fill), 1.0) * max(0.9 * fill, 0.4 * rim);\n"
    "}\n";

GLuint compile(GLenum type, const char *source) {
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) std::fprintf(stderr, "fast-forward icon: shader did not compile\n");
    return shader;
}

}  // namespace

namespace {

struct Place {
    int left, top, side;  // surface pixels, origin top left
};

Place place(int width, int height) {
    const int side = height / 18, right_margin = height / 120;
    return {width - right_margin - side, height / 180 - side / 4, side};
}

}  // namespace

bool valkyrie_fast_forward_icon_hit(int width, int height, float x, float y) {
    const Place at = place(width, height);
    // A finger's slack to the left and the sides; little below, where the Skip button is.
    return x >= at.left - at.side / 2 && x < width && y >= 0 && y < at.top + at.side + at.side / 4;
}

void valkyrie_draw_fast_forward_icon(int width, int height) {
    static GLuint program = 0;
    static GLint pixel_at = -1;
    GLint old_program = 0, old_buffer = 0, old_viewport[4], old_array = 0;
    glGetIntegerv(GL_CURRENT_PROGRAM, &old_program);
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &old_buffer);
    glGetIntegerv(GL_VIEWPORT, old_viewport);
    if (program == 0) {
        program = glCreateProgram();
        glAttachShader(program, compile(GL_VERTEX_SHADER, kVertex));
        glAttachShader(program, compile(GL_FRAGMENT_SHADER, kFragment));
        glBindAttribLocation(program, 0, "a_pos");
        glLinkProgram(program);
        pixel_at = glGetUniformLocation(program, "u_pixel");
    }
    // A vertex array the game left bound would take our attribute pointer.
    using BindVertexArray = void (*)(GLuint);
    static const auto bind_vertex_array =
        reinterpret_cast<BindVertexArray>(eglGetProcAddress("glBindVertexArrayOES"));
    if (bind_vertex_array != nullptr) {
        glGetIntegerv(0x85B5 /* GL_VERTEX_ARRAY_BINDING_OES */, &old_array);
        bind_vertex_array(0);
    }
    GLint enabled = 0, size = 4, type = GL_FLOAT, normalized = 0, stride = 0, buffer = 0;
    void *pointer = nullptr;
    glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &enabled);
    glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_SIZE, &size);
    glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_TYPE, &type);
    glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_NORMALIZED, &normalized);
    glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_STRIDE, &stride);
    glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING, &buffer);
    glGetVertexAttribPointerv(0, GL_VERTEX_ATTRIB_ARRAY_POINTER, &pointer);

    const GLenum caps[] = {GL_BLEND, GL_DEPTH_TEST, GL_STENCIL_TEST, GL_SCISSOR_TEST, GL_CULL_FACE};
    GLboolean was[5];
    for (int i = 0; i < 5; ++i) was[i] = glIsEnabled(caps[i]);
    GLint src_rgb = 0, dst_rgb = 0, src_a = 0, dst_a = 0;
    glGetIntegerv(GL_BLEND_SRC_RGB, &src_rgb);
    glGetIntegerv(GL_BLEND_DST_RGB, &dst_rgb);
    glGetIntegerv(GL_BLEND_SRC_ALPHA, &src_a);
    glGetIntegerv(GL_BLEND_DST_ALPHA, &dst_a);

    // The sign fills only the middle of its square, so the square may reach past the top edge: the sign itself is
    // height / 180 below it, clear of the Skip button's label on a 16:9 screen.
    const Place at = place(width, height);
    const int side = at.side;
    glViewport(at.left, height - at.top - side, side, side);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    for (int i = 1; i < 5; ++i) glDisable(caps[i]);
    glUseProgram(program);
    glUniform1f(pixel_at, 2.0f / static_cast<float>(side));
    static const float quad[] = {-1, -1, 1, -1, -1, 1, 1, 1};
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, quad);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    glBindBuffer(GL_ARRAY_BUFFER, static_cast<GLuint>(buffer));
    glVertexAttribPointer(0, size, static_cast<GLenum>(type), static_cast<GLboolean>(normalized), stride, pointer);
    if (!enabled) glDisableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, static_cast<GLuint>(old_buffer));
    if (bind_vertex_array != nullptr) bind_vertex_array(static_cast<GLuint>(old_array));
    glUseProgram(static_cast<GLuint>(old_program));
    for (int i = 0; i < 5; ++i) was[i] ? glEnable(caps[i]) : glDisable(caps[i]);
    glBlendFuncSeparate(src_rgb, dst_rgb, src_a, dst_a);
    glViewport(old_viewport[0], old_viewport[1], old_viewport[2], old_viewport[3]);
}
