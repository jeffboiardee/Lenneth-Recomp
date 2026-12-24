// Headless GLES 2.0 probe: loads ANGLE (libEGL + libGLESv2) at runtime,
// creates a Metal-backed pbuffer context, compiles a #version 100 shader,
// draws a triangle, and checks the read-back pixel.
#include <dlfcn.h>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <string>

typedef void* EGLDisplay;
typedef void* EGLContext;
typedef void* EGLSurface;
typedef void* EGLConfig;
typedef int32_t EGLint;
typedef unsigned int EGLBoolean;
typedef unsigned int EGLenum;
typedef intptr_t EGLAttrib;
typedef unsigned int GLenum;
typedef unsigned int GLuint;
typedef int GLint;
typedef int GLsizei;
typedef float GLfloat;
typedef char GLchar;
typedef unsigned char GLubyte;
typedef ptrdiff_t GLsizeiptr;

#define EGL_NO_DISPLAY ((EGLDisplay)0)
#define EGL_NO_CONTEXT ((EGLContext)0)
#define EGL_NO_SURFACE ((EGLSurface)0)
#define EGL_DEFAULT_DISPLAY ((void*)0)
#define EGL_NONE 0x3038
#define EGL_TRUE 1
#define EGL_SURFACE_TYPE 0x3033
#define EGL_PBUFFER_BIT 0x0001
#define EGL_RENDERABLE_TYPE 0x3040
#define EGL_OPENGL_ES2_BIT 0x0004
#define EGL_RED_SIZE 0x3024
#define EGL_GREEN_SIZE 0x3023
#define EGL_BLUE_SIZE 0x3022
#define EGL_ALPHA_SIZE 0x3021
#define EGL_WIDTH 0x3057
#define EGL_HEIGHT 0x3056
#define EGL_CONTEXT_CLIENT_VERSION 0x3098
#define EGL_OPENGL_ES_API 0x30A0
#define EGL_PLATFORM_ANGLE_ANGLE 0x3202
#define EGL_PLATFORM_ANGLE_TYPE_ANGLE 0x3203
#define EGL_PLATFORM_ANGLE_TYPE_METAL_ANGLE 0x3489
#define EGL_PLATFORM_ANGLE_DEVICE_TYPE_ANGLE 0x3209
#define EGL_PLATFORM_ANGLE_DEVICE_TYPE_HARDWARE_ANGLE 0x320A
#define EGL_EXTENSIONS 0x3055

#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_INFO_LOG_LENGTH 0x8B84
#define GL_COLOR_BUFFER_BIT 0x4000
#define GL_TRIANGLES 0x0004
#define GL_FLOAT 0x1406
#define GL_ARRAY_BUFFER 0x8892
#define GL_STATIC_DRAW 0x88E4
#define GL_RGBA 0x1908
#define GL_UNSIGNED_BYTE 0x1401
#define GL_VERSION 0x1F02
#define GL_RENDERER 0x1F01

namespace {

struct Egl {
    EGLDisplay (*GetPlatformDisplay)(EGLenum, void*, const EGLAttrib*);
    EGLBoolean (*Initialize)(EGLDisplay, EGLint*, EGLint*);
    EGLBoolean (*ChooseConfig)(EGLDisplay, const EGLint*, EGLConfig*, EGLint, EGLint*);
    EGLBoolean (*BindAPI)(EGLenum);
    EGLContext (*CreateContext)(EGLDisplay, EGLConfig, EGLContext, const EGLint*);
    EGLSurface (*CreatePbufferSurface)(EGLDisplay, EGLConfig, const EGLint*);
    EGLBoolean (*MakeCurrent)(EGLDisplay, EGLSurface, EGLSurface, EGLContext);
    EGLint (*GetError)();
    const char* (*QueryString)(EGLDisplay, EGLint);
};

struct Gl {
    void (*Viewport)(GLint, GLint, GLsizei, GLsizei);
    void (*ClearColor)(GLfloat, GLfloat, GLfloat, GLfloat);
    void (*Clear)(GLenum);
    GLuint (*CreateShader)(GLenum);
    void (*ShaderSource)(GLuint, GLsizei, const GLchar* const*, const GLint*);
    void (*CompileShader)(GLuint);
    void (*GetShaderiv)(GLuint, GLenum, GLint*);
    void (*GetShaderInfoLog)(GLuint, GLsizei, GLsizei*, GLchar*);
    GLuint (*CreateProgram)();
    void (*AttachShader)(GLuint, GLuint);
    void (*BindAttribLocation)(GLuint, GLuint, const GLchar*);
    void (*LinkProgram)(GLuint);
    void (*GetProgramiv)(GLuint, GLenum, GLint*);
    void (*UseProgram)(GLuint);
    void (*GenBuffers)(GLsizei, GLuint*);
    void (*BindBuffer)(GLenum, GLuint);
    void (*BufferData)(GLenum, GLsizeiptr, const void*, GLenum);
    void (*EnableVertexAttribArray)(GLuint);
    void (*VertexAttribPointer)(GLuint, GLint, GLenum, unsigned char, GLsizei, const void*);
    void (*DrawArrays)(GLenum, GLint, GLsizei);
    void (*ReadPixels)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void*);
    void (*Finish)();
    GLenum (*GetError)();
    const GLubyte* (*GetString)(GLenum);
};

template <typename T>
bool load(void* lib, const char* name, T& out) {
    out = reinterpret_cast<T>(dlsym(lib, name));
    if (!out) std::fprintf(stderr, "missing symbol: %s\n", name);
    return out != nullptr;
}

bool loadEgl(void* lib, Egl& e) {
    return load(lib, "eglGetPlatformDisplay", e.GetPlatformDisplay) &&
           load(lib, "eglInitialize", e.Initialize) &&
           load(lib, "eglChooseConfig", e.ChooseConfig) &&
           load(lib, "eglBindAPI", e.BindAPI) &&
           load(lib, "eglCreateContext", e.CreateContext) &&
           load(lib, "eglCreatePbufferSurface", e.CreatePbufferSurface) &&
           load(lib, "eglMakeCurrent", e.MakeCurrent) &&
           load(lib, "eglGetError", e.GetError) &&
           load(lib, "eglQueryString", e.QueryString);
}

bool loadGl(void* lib, Gl& g) {
    return load(lib, "glViewport", g.Viewport) &&
           load(lib, "glClearColor", g.ClearColor) &&
           load(lib, "glClear", g.Clear) &&
           load(lib, "glCreateShader", g.CreateShader) &&
           load(lib, "glShaderSource", g.ShaderSource) &&
           load(lib, "glCompileShader", g.CompileShader) &&
           load(lib, "glGetShaderiv", g.GetShaderiv) &&
           load(lib, "glGetShaderInfoLog", g.GetShaderInfoLog) &&
           load(lib, "glCreateProgram", g.CreateProgram) &&
           load(lib, "glAttachShader", g.AttachShader) &&
           load(lib, "glBindAttribLocation", g.BindAttribLocation) &&
           load(lib, "glLinkProgram", g.LinkProgram) &&
           load(lib, "glGetProgramiv", g.GetProgramiv) &&
           load(lib, "glUseProgram", g.UseProgram) &&
           load(lib, "glGenBuffers", g.GenBuffers) &&
           load(lib, "glBindBuffer", g.BindBuffer) &&
           load(lib, "glBufferData", g.BufferData) &&
           load(lib, "glEnableVertexAttribArray", g.EnableVertexAttribArray) &&
           load(lib, "glVertexAttribPointer", g.VertexAttribPointer) &&
           load(lib, "glDrawArrays", g.DrawArrays) &&
           load(lib, "glReadPixels", g.ReadPixels) &&
           load(lib, "glFinish", g.Finish) &&
           load(lib, "glGetError", g.GetError) &&
           load(lib, "glGetString", g.GetString);
}

GLuint compile(const Gl& g, GLenum type, const char* src) {
    GLuint s = g.CreateShader(type);
    g.ShaderSource(s, 1, &src, nullptr);
    g.CompileShader(s);
    GLint ok = 0;
    g.GetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024] = {0};
        g.GetShaderInfoLog(s, sizeof(log), nullptr, log);
        std::fprintf(stderr, "shader compile failed: %s\n", log);
        return 0;
    }
    return s;
}

}  // namespace

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : std::string(std::getenv("HOME") ? std::getenv("HOME") : "") + "/angle-build/electron-angle/lib";
    void* eglLib = dlopen((dir + "/libEGL.dylib").c_str(), RTLD_NOW | RTLD_LOCAL);
    void* glLib = dlopen((dir + "/libGLESv2.dylib").c_str(), RTLD_NOW | RTLD_LOCAL);
    if (!eglLib || !glLib) {
        std::fprintf(stderr, "dlopen failed: %s\n", dlerror());
        return 1;
    }

    Egl egl{};
    Gl gl{};
    if (!loadEgl(eglLib, egl) || !loadGl(glLib, gl)) return 1;

    const EGLAttrib displayAttribs[] = {
        EGL_PLATFORM_ANGLE_TYPE_ANGLE, EGL_PLATFORM_ANGLE_TYPE_METAL_ANGLE,
        EGL_PLATFORM_ANGLE_DEVICE_TYPE_ANGLE, EGL_PLATFORM_ANGLE_DEVICE_TYPE_HARDWARE_ANGLE,
        EGL_NONE,
    };
    EGLDisplay display = egl.GetPlatformDisplay(EGL_PLATFORM_ANGLE_ANGLE, EGL_DEFAULT_DISPLAY, displayAttribs);
    if (display == EGL_NO_DISPLAY) {
        std::fprintf(stderr, "eglGetPlatformDisplay failed: 0x%x\n", egl.GetError());
        return 1;
    }
    EGLint major = 0, minor = 0;
    if (!egl.Initialize(display, &major, &minor)) {
        std::fprintf(stderr, "eglInitialize failed: 0x%x\n", egl.GetError());
        return 1;
    }
    std::printf("EGL %d.%d\n", major, minor);

    const EGLint configAttribs[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
        EGL_NONE,
    };
    EGLConfig config = nullptr;
    EGLint numConfigs = 0;
    if (!egl.ChooseConfig(display, configAttribs, &config, 1, &numConfigs) || numConfigs < 1) {
        std::fprintf(stderr, "eglChooseConfig failed: 0x%x\n", egl.GetError());
        return 1;
    }
    egl.BindAPI(EGL_OPENGL_ES_API);

    const EGLint ctxAttribs[] = {EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE};
    EGLContext ctx = egl.CreateContext(display, config, EGL_NO_CONTEXT, ctxAttribs);
    if (ctx == EGL_NO_CONTEXT) {
        std::fprintf(stderr, "eglCreateContext failed: 0x%x\n", egl.GetError());
        return 1;
    }

    const int W = 16, H = 16;
    const EGLint pbufAttribs[] = {EGL_WIDTH, W, EGL_HEIGHT, H, EGL_NONE};
    EGLSurface surf = egl.CreatePbufferSurface(display, config, pbufAttribs);
    if (surf == EGL_NO_SURFACE || !egl.MakeCurrent(display, surf, surf, ctx)) {
        std::fprintf(stderr, "pbuffer/MakeCurrent failed: 0x%x\n", egl.GetError());
        return 1;
    }
    std::printf("GL_VERSION: %s\n", gl.GetString(GL_VERSION));
    std::printf("GL_RENDERER: %s\n", gl.GetString(GL_RENDERER));

    const char* vs =
        "#version 100\n"
        "attribute vec2 aPos;\n"
        "void main() { gl_Position = vec4(aPos, 0.0, 1.0); }\n";
    const char* fs =
        "#version 100\n"
        "precision mediump float;\n"
        "void main() { gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); }\n";
    GLuint vsh = compile(gl, GL_VERTEX_SHADER, vs);
    GLuint fsh = compile(gl, GL_FRAGMENT_SHADER, fs);
    if (!vsh || !fsh) return 1;

    GLuint prog = gl.CreateProgram();
    gl.AttachShader(prog, vsh);
    gl.AttachShader(prog, fsh);
    gl.BindAttribLocation(prog, 0, "aPos");
    gl.LinkProgram(prog);
    GLint linked = 0;
    gl.GetProgramiv(prog, GL_LINK_STATUS, &linked);
    if (!linked) {
        std::fprintf(stderr, "link failed\n");
        return 1;
    }
    gl.UseProgram(prog);

    const GLfloat tri[] = {-1.f, -1.f, 3.f, -1.f, -1.f, 3.f};
    GLuint vbo = 0;
    gl.GenBuffers(1, &vbo);
    gl.BindBuffer(GL_ARRAY_BUFFER, vbo);
    gl.BufferData(GL_ARRAY_BUFFER, sizeof(tri), tri, GL_STATIC_DRAW);
    gl.EnableVertexAttribArray(0);
    gl.VertexAttribPointer(0, 2, GL_FLOAT, 0, 0, nullptr);

    gl.Viewport(0, 0, W, H);
    gl.ClearColor(0.f, 0.f, 1.f, 1.f);
    gl.Clear(GL_COLOR_BUFFER_BIT);
    gl.DrawArrays(GL_TRIANGLES, 0, 3);
    gl.Finish();

    unsigned char px[4] = {0, 0, 0, 0};
    gl.ReadPixels(W / 2, H / 2, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
    std::printf("center pixel: %u %u %u %u\n", px[0], px[1], px[2], px[3]);
    const bool pass = px[0] > 200 && px[1] < 32 && px[2] < 32;
    std::printf("%s: triangle draw via GLES 2.0 shader\n", pass ? "PASS" : "FAIL");
    return pass ? 0 : 1;
}
