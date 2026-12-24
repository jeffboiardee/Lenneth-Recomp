// Host test for the hand-ported GLProgram link, uniform, and cache paths (gl_program.cpp,
// gl_program_slots.cpp). GL imports are forwarded to ANGLE loaded at runtime, so the test does not
// include the engine headers, whose variadic GL declarations conflict with the typed ones here.
//
// The uniform name strings are the cocos2d-x defaults and are unverified against the game binary.
#include <dlfcn.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <string>
#include <unordered_map>
#include <utility>

#include "data_image.h"

namespace {

using GLuint = unsigned int;
using GLenum = unsigned int;
using GLint = int;
using GLsizei = int;
using GLfloat = float;
using GLchar = char;
using GLsizeiptr = long;
using EGLint = int32_t;
using EGLAttrib = intptr_t;
using EGLBoolean = unsigned int;
using EGLenum = unsigned int;
using EGLDisplay = void *;
using EGLConfig = void *;
using EGLContext = void *;
using EGLSurface = void *;

constexpr EGLint kEglNone = 0x3038;

struct Egl {
    EGLDisplay (*GetPlatformDisplay)(EGLenum, void *, const EGLAttrib *);
    EGLBoolean (*Initialize)(EGLDisplay, EGLint *, EGLint *);
    EGLBoolean (*ChooseConfig)(EGLDisplay, const EGLint *, EGLConfig *, EGLint, EGLint *);
    EGLBoolean (*BindAPI)(EGLenum);
    EGLContext (*CreateContext)(EGLDisplay, EGLConfig, EGLContext, const EGLint *);
    EGLSurface (*CreatePbufferSurface)(EGLDisplay, EGLConfig, const EGLint *);
    EGLBoolean (*MakeCurrent)(EGLDisplay, EGLSurface, EGLSurface, EGLContext);
};

struct Gl {
    GLuint (*CreateShader)(GLenum);
    void (*ShaderSource)(GLuint, GLsizei, const GLchar *const *, const GLint *);
    void (*CompileShader)(GLuint);
    void (*GetShaderiv)(GLuint, GLenum, GLint *);
    void (*GetShaderInfoLog)(GLuint, GLsizei, GLsizei *, GLchar *);
    GLuint (*CreateProgram)();
    void (*AttachShader)(GLuint, GLuint);
    void (*BindAttribLocation)(GLuint, GLuint, const GLchar *);
    void (*LinkProgram)(GLuint);
    void (*GetProgramiv)(GLuint, GLenum, GLint *);
    void (*GetProgramInfoLog)(GLuint, GLsizei, GLsizei *, GLchar *);
    void (*GetActiveAttrib)(GLuint, GLuint, GLsizei, GLsizei *, GLint *, GLenum *, GLchar *);
    void (*GetActiveUniform)(GLuint, GLuint, GLsizei, GLsizei *, GLint *, GLenum *, GLchar *);
    GLint (*GetAttribLocation)(GLuint, const GLchar *);
    GLint (*GetUniformLocation)(GLuint, const GLchar *);
    void (*Uniform1i)(GLint, GLint);
    void (*UseProgram)(GLuint);
    void (*DeleteShader)(GLuint);
    void (*DeleteProgram)(GLuint);
    GLenum (*GetError)();
};

Egl egl{};
Gl gl{};

template <typename T>
bool load(void *lib, const char *name, T &out) {
    out = reinterpret_cast<T>(dlsym(lib, name));
    if (!out) std::fprintf(stderr, "missing symbol: %s\n", name);
    return out != nullptr;
}

bool initAngle(const std::string &dir) {
    void *eglLib = dlopen((dir + "/libEGL.dylib").c_str(), RTLD_NOW | RTLD_LOCAL);
    void *glLib = dlopen((dir + "/libGLESv2.dylib").c_str(), RTLD_NOW | RTLD_LOCAL);
    if (!eglLib || !glLib) {
        std::fprintf(stderr, "dlopen failed: %s\n", dlerror());
        return false;
    }
    const bool loaded =
        load(eglLib, "eglGetPlatformDisplay", egl.GetPlatformDisplay) &&
        load(eglLib, "eglInitialize", egl.Initialize) &&
        load(eglLib, "eglChooseConfig", egl.ChooseConfig) &&
        load(eglLib, "eglBindAPI", egl.BindAPI) &&
        load(eglLib, "eglCreateContext", egl.CreateContext) &&
        load(eglLib, "eglCreatePbufferSurface", egl.CreatePbufferSurface) &&
        load(eglLib, "eglMakeCurrent", egl.MakeCurrent) &&
        load(glLib, "glCreateShader", gl.CreateShader) &&
        load(glLib, "glShaderSource", gl.ShaderSource) &&
        load(glLib, "glCompileShader", gl.CompileShader) &&
        load(glLib, "glGetShaderiv", gl.GetShaderiv) &&
        load(glLib, "glGetShaderInfoLog", gl.GetShaderInfoLog) &&
        load(glLib, "glCreateProgram", gl.CreateProgram) &&
        load(glLib, "glAttachShader", gl.AttachShader) &&
        load(glLib, "glBindAttribLocation", gl.BindAttribLocation) &&
        load(glLib, "glLinkProgram", gl.LinkProgram) &&
        load(glLib, "glGetProgramiv", gl.GetProgramiv) &&
        load(glLib, "glGetProgramInfoLog", gl.GetProgramInfoLog) &&
        load(glLib, "glGetActiveAttrib", gl.GetActiveAttrib) &&
        load(glLib, "glGetActiveUniform", gl.GetActiveUniform) &&
        load(glLib, "glGetAttribLocation", gl.GetAttribLocation) &&
        load(glLib, "glGetUniformLocation", gl.GetUniformLocation) &&
        load(glLib, "glUniform1i", gl.Uniform1i) &&
        load(glLib, "glUseProgram", gl.UseProgram) &&
        load(glLib, "glDeleteShader", gl.DeleteShader) &&
        load(glLib, "glDeleteProgram", gl.DeleteProgram) &&
        load(glLib, "glGetError", gl.GetError);
    if (!loaded) return false;

    const EGLAttrib displayAttribs[] = {
        0x3203, 0x3489,  // EGL_PLATFORM_ANGLE_TYPE_ANGLE = Metal
        0x3209, 0x320A,  // EGL_PLATFORM_ANGLE_DEVICE_TYPE_ANGLE = hardware
        kEglNone,
    };
    EGLDisplay display = egl.GetPlatformDisplay(0x3202, nullptr, displayAttribs);
    EGLint major = 0, minor = 0;
    if (display == nullptr || !egl.Initialize(display, &major, &minor)) return false;
    const EGLint configAttribs[] = {
        0x3033, 0x0001,  // EGL_SURFACE_TYPE = PBUFFER_BIT
        0x3040, 0x0004,  // EGL_RENDERABLE_TYPE = OPENGL_ES2_BIT
        0x3024, 8, 0x3023, 8, 0x3022, 8, 0x3021, 8,
        kEglNone,
    };
    EGLConfig config = nullptr;
    EGLint numConfigs = 0;
    if (!egl.ChooseConfig(display, configAttribs, &config, 1, &numConfigs) || numConfigs < 1) return false;
    egl.BindAPI(0x30A0);  // EGL_OPENGL_ES_API
    const EGLint ctxAttribs[] = {0x3098, 2, kEglNone};  // EGL_CONTEXT_CLIENT_VERSION
    EGLContext ctx = egl.CreateContext(display, config, nullptr, ctxAttribs);
    const EGLint pbufAttribs[] = {0x3057, 16, 0x3056, 16, kEglNone};
    EGLSurface surf = egl.CreatePbufferSurface(display, config, pbufAttribs);
    return ctx && surf && egl.MakeCurrent(display, surf, surf, ctx);
}

GLuint compile(GLenum type, const char *src) {
    GLuint s = gl.CreateShader(type);
    gl.ShaderSource(s, 1, &src, nullptr);
    gl.CompileShader(s);
    GLint ok = 0;
    gl.GetShaderiv(s, 0x8B81, &ok);  // GL_COMPILE_STATUS
    if (!ok) {
        char log[1024] = {0};
        gl.GetShaderInfoLog(s, sizeof(log), nullptr, log);
        std::fprintf(stderr, "shader compile failed: %s\n", log);
        return 0;
    }
    return s;
}

}  // namespace

// Forward declarations of the hand-ported functions under test.
struct GLProgram;
bool cocos2d_GLProgram_link(GLProgram *self);
void cocos2d_GLProgram_updateUniforms(GLProgram *self);
bool cocos2d_GLProgram_updateUniformLocation(GLProgram *self, int location, void *data, unsigned int bytes);

// GL imports used by gl_program.cpp and gl_program_slots.cpp, forwarded to ANGLE.
extern "C" {
void glDeleteShader(unsigned int shader) { gl.DeleteShader(shader); }
void glGetProgramiv(unsigned int program, unsigned int pname, int *params) { gl.GetProgramiv(program, pname, params); }
void glLinkProgram(unsigned int program) { gl.LinkProgram(program); }
void glUniform1i(int location, int v0) { gl.Uniform1i(location, v0); }
int glGetUniformLocation(unsigned int program, const char *name) { return gl.GetUniformLocation(program, name); }
int glGetAttribLocation(unsigned int program, const char *name) { return gl.GetAttribLocation(program, name); }
unsigned int glGetError(void) { return gl.GetError(); }
void glGetProgramInfoLog(unsigned int program, int bufSize, int *length, char *infoLog) {
    gl.GetProgramInfoLog(program, bufSize, length, infoLog);
}
void glGetActiveAttrib(unsigned int program, unsigned int index, int bufSize, int *length, int *size,
                       unsigned int *type, char *name) {
    gl.GetActiveAttrib(program, index, bufSize, length, size, type, name);
}
void glGetActiveUniform(unsigned int program, unsigned int index, int bufSize, int *length, int *size,
                        unsigned int *type, char *name) {
    gl.GetActiveUniform(program, index, bufSize, length, size, type, name);
}
// Engine allocator used for list nodes. ndk_umap allocates with operator new, so release with operator delete.
void lift_delete(void *p) { ::operator delete(p); }
}

void cocos2d_GL_useProgram(unsigned int program) { gl.UseProgram(program); }
void cocos2d_GL_deleteProgram(unsigned int program) { gl.DeleteProgram(program); }

// Test provider for the engine's predefined attribute binding. Program id is read from +0xc.
void cocos2d_GLProgram_bindPredefinedVertexAttribs(GLProgram *self) {
    const GLuint program = *reinterpret_cast<GLuint *>(reinterpret_cast<unsigned char *>(self) + 0xc);
    gl.BindAttribLocation(program, 0, "a_position");
    gl.BindAttribLocation(program, 1, "a_color");
    gl.BindAttribLocation(program, 2, "a_texCoord");
}

// Uniform name slots. gl_program.cpp reads *(const char **)slot, so each slot holds a char pointer.
namespace {

using UniformCache = std::unordered_map<int, std::pair<void *, unsigned int>>;

// GLProgram is 0xd8 bytes. Zeroed tables at +0x50 and +0x78 are valid empty ndk_umap tables.
// The uniform cache at +0xa0 is a libc++ map, so it must be placement-constructed.
struct ProgramBuffer {
    alignas(16) unsigned char bytes[0xd8];

    ProgramBuffer() {
        std::memset(bytes, 0, sizeof(bytes));
        new (bytes + 0xa0) UniformCache();
    }
    ~ProgramBuffer() { reinterpret_cast<UniformCache *>(bytes + 0xa0)->~UniformCache(); }
    GLProgram *self() { return reinterpret_cast<GLProgram *>(bytes); }
    int &at(long offset) { return *reinterpret_cast<int *>(bytes + offset); }
};

bool buildProgram(ProgramBuffer &p, const char *vsSrc, const char *fsSrc) {
    GLuint vs = compile(0x8B31, vsSrc);  // GL_VERTEX_SHADER
    GLuint fs = compile(0x8B30, fsSrc);  // GL_FRAGMENT_SHADER
    if (!vs || !fs) return false;
    GLuint prog = gl.CreateProgram();
    gl.AttachShader(prog, vs);
    gl.AttachShader(prog, fs);
    p.at(0xc) = static_cast<int>(prog);
    p.at(0x10) = static_cast<int>(vs);
    p.at(0x14) = static_cast<int>(fs);
    return true;
}

const char *kVertex =
    "#version 100\n"
    "attribute vec4 a_position;\n"
    "attribute vec4 a_color;\n"
    "attribute vec2 a_texCoord;\n"
    "uniform mat4 CC_MVPMatrix;\n"
    "varying vec4 v_color;\n"
    "varying vec2 v_texCoord;\n"
    "void main() {\n"
    "    gl_Position = CC_MVPMatrix * a_position;\n"
    "    v_color = a_color;\n"
    "    v_texCoord = a_texCoord;\n"
    "}\n";

const char *kFragment =
    "#version 100\n"
    "precision mediump float;\n"
    "varying vec4 v_color;\n"
    "varying vec2 v_texCoord;\n"
    "uniform vec4 CC_Time;\n"
    "uniform sampler2D CC_Texture0;\n"
    "void main() {\n"
    "    gl_FragColor = texture2D(CC_Texture0, v_texCoord) * v_color * CC_Time;\n"
    "}\n";

// Varying v_color is declared vec2 here but vec4 in the vertex shader, so the link fails.
const char *kMismatchedFragment =
    "#version 100\n"
    "precision mediump float;\n"
    "varying vec2 v_color;\n"
    "varying vec2 v_texCoord;\n"
    "void main() {\n"
    "    gl_FragColor = vec4(v_color, v_texCoord);\n"
    "}\n";

int failures = 0;

void check(bool cond, const char *what) {
    std::printf("%s: %s\n", cond ? "PASS" : "FAIL", what);
    if (!cond) ++failures;
}

void testLinkSucceeds() {
    ProgramBuffer p;
    if (!buildProgram(p, kVertex, kFragment)) {
        check(false, "good shaders compile");
        return;
    }
    const bool linked = cocos2d_GLProgram_link(p.self());
    check(linked, "good program links");
    check(p.at(0x10) == 0 && p.at(0x14) == 0, "shader ids cleared after link");
    check(p.at(0xc) != 0, "program id kept after successful link");

    cocos2d_GLProgram_updateUniforms(p.self());
    // Locations are at +0x18 + 4*index. Index 0 is CC_AmbientColor (absent), 3 is CC_MVPMatrix,
    // 5 is CC_Time, and 9 is CC_Texture0.
    check(p.at(0x18) == -1, "absent CC_AmbientColor has location -1");
    check(p.at(0x18 + 4 * 3) >= 0, "CC_MVPMatrix has a location");
    check(p.at(0x18 + 4 * 5) >= 0, "CC_Time has a location");
    check(p.at(0x18 + 4 * 9) >= 0, "CC_Texture0 has a location");
}

void testLinkFailureDeletesProgram() {
    ProgramBuffer p;
    if (!buildProgram(p, kVertex, kMismatchedFragment)) {
        check(false, "mismatched shaders compile");
        return;
    }
    const bool linked = cocos2d_GLProgram_link(p.self());
    check(!linked, "mismatched varyings fail to link");
    check(p.at(0xc) == 0, "program id cleared after failed link");
}

void testUniformCacheSkipsUnchangedValues() {
    ProgramBuffer p;
    float v[4] = {1.f, 2.f, 3.f, 4.f};
    check(cocos2d_GLProgram_updateUniformLocation(p.self(), 5, v, sizeof(v)), "first write is cached as changed");
    check(!cocos2d_GLProgram_updateUniformLocation(p.self(), 5, v, sizeof(v)), "identical write is skipped");
    v[0] = 9.f;
    check(cocos2d_GLProgram_updateUniformLocation(p.self(), 5, v, sizeof(v)), "changed write is applied");
    check(!cocos2d_GLProgram_updateUniformLocation(p.self(), -1, v, sizeof(v)), "negative location is rejected");
}

}  // namespace

int main(int argc, char **argv) {
    const std::string dir = argc > 1 ? argv[1] : std::string(std::getenv("HOME") ? std::getenv("HOME") : "") + "/angle-build/electron-angle/lib";
    if (!initAngle(dir)) {
        std::fprintf(stderr, "ANGLE initialisation failed\n");
        return 1;
    }
    if (argc > 2 && lift_data_load(argv[2]) != 0) {
        std::fprintf(stderr, "data image load failed: %s\n", argv[2]);
        return 1;
    }
    testLinkSucceeds();
    testLinkFailureDeletesProgram();
    testUniformCacheSkipsUnchangedValues();
    std::printf("%s: gl_program link/uniform host test (%d failures)\n", failures ? "FAIL" : "PASS", failures);
    return failures ? 1 : 0;
}
